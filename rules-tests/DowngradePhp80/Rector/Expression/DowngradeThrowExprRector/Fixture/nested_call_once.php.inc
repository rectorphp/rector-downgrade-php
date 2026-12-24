<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class NestedCallOnce
{
    public function run($key)
    {
        $this->save($this->resolveId() ?? throw new \RuntimeException());
        $items = [$this->resolveId() ?? throw new \RuntimeException()];
        $name = 'some ' . ($this->resolveId() ?? throw new \RuntimeException());
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class NestedCallOnce
{
    public function run($key)
    {
        $result = $this->resolveId();
        if ($result === null) {
            throw new \RuntimeException();
        }
        $this->save($result);
        $result = $this->resolveId();
        if ($result === null) {
            throw new \RuntimeException();
        }
        $items = [$result];
        $result = $this->resolveId();
        if ($result === null) {
            throw new \RuntimeException();
        }
        $name = 'some ' . ($result);
    }
}

?>
