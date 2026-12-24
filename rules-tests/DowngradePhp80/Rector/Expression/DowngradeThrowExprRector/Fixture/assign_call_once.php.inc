<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class AssignCallOnce
{
    public function run()
    {
        $id = $this->resolveId() ?? throw new \RuntimeException();
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class AssignCallOnce
{
    public function run()
    {
        $id = $this->resolveId();
        if ($id === null) {
            throw new \RuntimeException();
        }
    }
}

?>
