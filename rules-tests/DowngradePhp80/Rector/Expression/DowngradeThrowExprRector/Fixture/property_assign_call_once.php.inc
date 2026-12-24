<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class PropertyAssignCallOnce
{
    public function run($key)
    {
        $this->id = $this->resolveId() ?? throw new \RuntimeException();
        $this->items[$key] = $this->resolveId() ?? throw new \RuntimeException();
        self::$id = $this->resolveId() ?? throw new \RuntimeException();
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class PropertyAssignCallOnce
{
    public function run($key)
    {
        $result = $this->resolveId();
        if ($result === null) {
            throw new \RuntimeException();
        }
        $this->id = $result;
        $result = $this->resolveId();
        if ($result === null) {
            throw new \RuntimeException();
        }
        $this->items[$key] = $result;
        $result = $this->resolveId();
        if ($result === null) {
            throw new \RuntimeException();
        }
        self::$id = $result;
    }
}

?>
