<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class TwoCalls
{
    public function run()
    {
        $items = [$this->first() ?? throw new \LogicException(), $this->second() ?? throw new \RuntimeException()];
        $result = [$this->first() ?? throw new \LogicException()];
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class TwoCalls
{
    public function run()
    {
        $result = $this->first();
        if ($result === null) {
            throw new \LogicException();
        }
        $result2 = $this->second();
        if ($result2 === null) {
            throw new \RuntimeException();
        }
        $items = [$result, $result2];
        $result2 = $this->first();
        if ($result2 === null) {
            throw new \LogicException();
        }
        $result = [$result2];
    }
}

?>
